#include "3DRoleEx.h"
#include "GameDataSet.h"
#include <stdio.h>
#include <new>

static const char* const s_szNoAttachment = "";

C3DRoleEx::C3DRoleEx()
{
	m_a = 0.3f;
	m_LightOffset.x = 0;
	m_LightOffset.y = 0;
	m_LightOffset.z = -1000.0f;
	m_nShadowType = 2;
	m_nAsb = -1;
	m_nAdb = -1;
}

C3DRoleEx::~C3DRoleEx()
{
	this->DelPart(NULL);
}

DWORD C3DRoleEx::Release()
{
	if (this)
		delete this;
	return 0;
}

void C3DRoleEx::SetFrame(DWORD dwFrame)
{
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart)
			it->second->pPart->SetFrame(dwFrame);
}

void C3DRoleEx::SetBlendFrame(DWORD dwFrame)
{
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart)
			it->second->pPart->SetBlendFrame(dwFrame);
}

void C3DRoleEx::SetARGB(float alpha, float red, float green, float blue)
{
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart)
			it->second->pPart->SetARGB(alpha, red, green, blue);
}

void C3DRoleEx::SetTexture(I3DTexture* pTexture, I3DTexture* pMixTexture, const char* pszKind)
{
	if (!pszKind)
	{
		for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
			if (it->second && it->second->pPart)
				it->second->pPart->SetTexture(pTexture, pMixTexture);
		return;
	}
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it != m_mapNode.end() && it->second && it->second->pPart)
		it->second->pPart->SetTexture(pTexture, pMixTexture);
}

void C3DRoleEx::SetDrawType(int nType, const char* pszKind)
{
	if (!pszKind)
	{
		for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
			if (it->second && it->second->pPart)
				it->second->pPart->SetDrawType(nType);
		return;
	}
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it != m_mapNode.end() && it->second && it->second->pPart)
		it->second->pPart->SetDrawType(nType);
}

void C3DRoleEx::Move(float x, float y, float z, const char* pszKind)
{
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart && (!pszKind || it->first == pszKind))
			it->second->pPart->Move(x, y, z);
}

void C3DRoleEx::Rotate(float x, float y, float z, const char* pszKind)
{
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart && (!pszKind || it->first == pszKind))
			it->second->pPart->Rotate(x, y, z);
}

void C3DRoleEx::Scale(float x, float y, float z, const char* pszKind)
{
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart && (!pszKind || it->first == pszKind))
			it->second->pPart->Scale(x, y, z);
}

void C3DRoleEx::AddEffect(const char* pszIndex, const char* pszKind, BOOL bForce)
{
	if (!pszIndex)
		return;
	if (!pszKind)
	{
		for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
			if (it->second && it->second->pPart)
				it->second->pPart->AddEffect(pszIndex, bForce);
		return;
	}
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it != m_mapNode.end() && it->second && it->second->pPart)
		it->second->pPart->AddEffect(pszIndex, bForce);
}

void C3DRoleEx::Clear3DEffect(const char* pszIndex, const char* pszKind)
{
	if (!pszKind)
	{
		for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
			if (it->second && it->second->pPart)
				it->second->pPart->Clear3DEffect(pszIndex);
		return;
	}
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it != m_mapNode.end() && it->second && it->second->pPart)
		it->second->pPart->Clear3DEffect(pszIndex);
}

RolePartNode* C3DRoleEx::GetNode(const char* pszKind)
{
	if (!pszKind || !*pszKind)
		return NULL;
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it == m_mapNode.end())
		return NULL;
	return it->second;
}

void C3DRoleEx::SetAttachment(const char* pszKind, const char* pszBone, const char* pszParentKind)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (!pNode)
		return;
	if (pszBone && _stricmp("none", pszBone) != 0 && pszParentKind && _stricmp("none", pszParentKind) != 0)
	{
		pNode->strBone = pszBone;
		pNode->strParent = pszParentKind;
	}
	else
	{
		pNode->strBone = s_szNoAttachment;
		pNode->strParent = s_szNoAttachment;
	}
}

void C3DRoleEx::SetMotion(const char* pszKind, I3DMotion* pMotion)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (pNode && pNode->pPart)
		pNode->pPart->SetMotion(pMotion);
}

void C3DRoleEx::SetBlendMotion(const char* pszKind, I3DMotion* pMotion, float fWeight)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (pNode && pNode->pPart)
		pNode->pPart->SetBlendMotion(pMotion, fWeight);
}

void C3DRoleEx::SetDefaultMotion(const char* pszKind)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (pNode && pNode->pPart)
		pNode->pPart->SetDefaultMotion();
}

void C3DRoleEx::ClearMatrix(const char* pszKind)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (pNode && pNode->pPart)
		pNode->pPart->ClearMatrix();
}

BOOL C3DRoleEx::AddPart(const char* pszPartName, const char* pszBone, const char* pszParentKind, OBJID id)
{
	IF_NOT (pszPartName)
		return false;

	this->DelPart(pszPartName);

	C3DRolePart* pPart = new (std::nothrow) C3DRolePart;
	IF_NOT (pPart)
		return false;

	if (!pPart->Create(pszPartName, id, NULL) && id != 0)
	{
		SAFE_DELETE(pPart);
		return false;
	}

	RolePartNode* pInfo = new (std::nothrow) RolePartNode;

	IF_NOT (pInfo)
	{
		SAFE_DELETE(pPart);
		return false;
	}
	pInfo->pPart = pPart;
	if (pszBone && _stricmp("none", pszBone) != 0 && pszParentKind && _stricmp("none", pszParentKind) != 0)
	{
		pInfo->strBone = pszBone;
		pInfo->strParent = pszParentKind;
	}
	else
	{
		pInfo->strBone = s_szNoAttachment;
		pInfo->strParent = s_szNoAttachment;
	}
	m_mapNode[pszPartName] = pInfo;
	return true;
}

BOOL C3DRoleEx::AddPartMesh(const char* pszKind, const char* pszPartKind, OBJID id)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (!pNode || !pNode->pPart)
		return false;
	return pNode->pPart->AddPart(pszPartKind, id);
}

BOOL C3DRoleEx::ReplacePartMesh(const char* pszKind, const char* pszPartKind, OBJID id)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (!pNode || !pNode->pPart)
		return false;
	return pNode->pPart->ReplacePart(pszPartKind, id);
}

BOOL C3DRoleEx::IsPartLoaded(const char* pszKind)
{
	if (!pszKind)
		return false;
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it == m_mapNode.end())
		return false;
	RolePartNode* pNode = it->second;
	if (!pNode)
		return false;
	if (!pNode->pPart)
		return false;
	return pNode->pPart->IsLoaded() ? true : false;
}

void C3DRoleEx::DelPart(const char* pszKind)
{
	if (!pszKind)
	{
		for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
			SAFE_DELETE(it->second);
		m_mapNode.clear();
		return;
	}
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it != m_mapNode.end())
	{
		SAFE_DELETE(it->second);
		m_mapNode.erase(it);
	}
}

BOOL C3DRoleEx::GetPart(const char* pszKind)
{
	if (!pszKind)
		return false;
	return m_mapNode.find(pszKind) != m_mapNode.end();
}

void C3DRoleEx::CollectTrackers(RolePartNode* pNode, std::deque<C3MotionTracker>& setTracker)
{
	while (pNode && !pNode->strBone.empty() && !pNode->strParent.empty())
	{
		RolePartNode* pParent = this->GetNode(pNode->strParent.c_str());
		if (!pParent || !pParent->pPart)
			return;
		C3MotionTracker tracker = pParent->pPart->GetVirtualMotion(pNode->strBone.c_str());
		if (!tracker.lpMotion)
			return;
		setTracker.push_front(tracker);
		pNode = pParent;
	}
}

bool C3DRoleEx::GetMatrix(const char* pszKind, const char* pszBone, D3DXMATRIXA16* pMatrix)
{
	D3DXMatrixIdentity(pMatrix);
	RolePartNode* pNode = this->GetNode(pszKind);
	if (!pNode)
		return false;
	C3DRolePart* pPart = pNode->pPart;
	IF_NOT (pPart)
		return false;
	std::deque<C3MotionTracker> setTracker;
	this->CollectTrackers(pNode, setTracker);
	for (DWORD i = 0; i < setTracker.size(); i++)
	{
		D3DXMATRIXA16 matrix;
		CMyBitmap::Motion_GetMatrix_Blend(setTracker[i], 0, &matrix);
		D3DXVec3TransformCoord((D3DXVECTOR3*) &matrix._41, (D3DXVECTOR3*) &matrix._41, setTracker[i].lpMatrix);
		D3DXMatrixMultiply(pMatrix, &matrix, pMatrix);
	}
	C3MotionTracker tracker = pPart->GetVirtualMotion(pszBone);
	if (tracker.lpMotion)
	{
		D3DXMATRIXA16 matrix;
		CMyBitmap::Motion_GetMatrix_Blend(tracker, 0, &matrix);
		D3DXVec3TransformCoord((D3DXVECTOR3*) &matrix._41, (D3DXVECTOR3*) &matrix._41, tracker.lpMatrix);
		D3DXMatrixMultiply(pMatrix, &matrix, pMatrix);
	}
	return true;
}

void C3DRoleEx::Draw(const char* pszKind, D3DXMATRIXA16* pMatrixBase, D3DXMATRIXA16* pMatrixWorld, bool bClearMatrix)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (!pNode)
		return;
	C3DRolePart* pPart = pNode->pPart;
	IF_NOT (pPart)
		return;
	std::deque<C3MotionTracker> setTracker;
	this->CollectTrackers(pNode, setTracker);
	D3DXMATRIXA16 matrixLocal = *pMatrixBase;
	for (DWORD i = 0; i < setTracker.size(); i++)
	{
		D3DXMATRIXA16 matrix;
		CMyBitmap::Motion_GetMatrix_Blend(setTracker[i], 0, &matrix);
		D3DXVec3TransformCoord((D3DXVECTOR3*) &matrix._41, (D3DXVECTOR3*) &matrix._41, setTracker[i].lpMatrix);
		D3DXMatrixMultiply(&matrixLocal, &matrix, &matrixLocal);
	}
	pPart->SetPhyMatrix(&matrixLocal, pMatrixWorld);
	CMyBitmap::PrepareModle();
	pPart->SetTexture(NULL, NULL);
	pPart->Draw(m_nShadowType, &m_LightOffset, m_a, m_nAsb, m_nAdb);
	if (bClearMatrix)
		pPart->ClearMatrix();
}

BOOL C3DRoleEx::HitTest(int nScrX, int nScrY, int nMapX, int nMapY, const char* pszKind)
{
	D3DXVECTOR3 vFrom, vDir;
	CMyBitmap::ScrRayBuild(nScrX, nScrY, vFrom, vDir);
	if (pszKind)
	{
		RolePartNode* pNode = this->GetNode(pszKind);
		if (!pNode || !pNode->pPart)
			return false;
		return pNode->pPart->HitTest(&vFrom, &vDir);
	}
	for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
		if (it->second && it->second->pPart && it->second->pPart->HitTest(&vFrom, &vDir))
			return true;
	return false;
}

bool C3DRoleEx::TestEffect(const char* pszIndex, const char* pszKind)
{
	if (!pszKind)
	{
		for (MAP_ROLEPARTNODE::iterator it = m_mapNode.begin(); it != m_mapNode.end(); ++it)
			if (it->second && it->second->pPart && it->second->pPart->TestEffect(pszIndex))
				return true;
		return false;
	}
	MAP_ROLEPARTNODE::iterator it = m_mapNode.find(pszKind);
	if (it == m_mapNode.end() || !it->second || !it->second->pPart)
		return false;
	return it->second->pPart->TestEffect(pszIndex);
}

IGame3DEffect* C3DRoleEx::QueryGame3DEffect(const char* pszKind)
{
	RolePartNode* pNode = this->GetNode(pszKind);
	if (!pNode || !pNode->pPart)
		return NULL;
	return pNode->pPart->QueryGame3DEffectEx();
}

I3DRole* I3DRoleCreate ( void )
{
	C3DRoleEx* pRole = new (std::nothrow) C3DRoleEx;
	if (!pRole)
		return NULL;
	return pRole;
}

void LoadAdjustConfig ( void )
{
	FILE* fp = fopen("ini/role3d.ini", "r");
	if (fp)
	{
		int nRead = fscanf(fp, "%d %d %d %d\n", &g_nAdjustOblique, &g_nAdjustSimpleObj, &g_nAdjustEffect, &g_nAdjustEffectOrder);
		fclose(fp);
		if (nRead == 4)
			return;
	}
	g_nAdjustOblique = CMyBitmap::GetObliqueAngle();
	g_nAdjustSimpleObj = CMyBitmap::GetObliqueAngle();
	g_nAdjustEffect = CMyBitmap::GetObliqueAngle();
	g_nAdjustEffectOrder = 0;
}
