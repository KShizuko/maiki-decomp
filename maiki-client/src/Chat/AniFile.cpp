#include "AniFile.h"
#include "BaseFunc.h"

CAniFile::CAniFile()
{
	memset(m_szFileName, 0, sizeof(m_szFileName));
}

CAniFile::~CAniFile()
{
	for (VECTOR_ANIINFO::iterator it = m_setAniInfo.begin(); it != m_setAniInfo.end(); it++)
	{
		it->setFrame.clear();
		it->strIndex = "";
	}
	m_setAniInfo.clear();
}

bool CAniFile::Load(const char* pszFile)
{
	if (!pszFile)
		return false;

	FILE* fp = fopen(pszFile, "r");
	if (!fp)
		return false;

	char szLine[1024] = "";
	while (true)
	{
		if (!fgets(szLine, 1024, fp))
		{
			fclose(fp);
			::DebugMsg("total %d ani info found in %s", m_setAniInfo.size(), pszFile);
			fclose(fp);
			strcpy(m_szFileName, pszFile);
			return true;
		}

		int nLen = strlen(szLine);
		if (nLen <= 0)
			continue;
		if (szLine[0] != '[')
			continue;
		if (szLine[nLen-1] == '\n')
			szLine[nLen-1] = '\0';

		char szTitle[MAX_PATH] = "";
		if (1 != sscanf(szLine, "[%s", szTitle))
			continue;

		char* p = strchr(szTitle, ']');
		if (p)
			*p = '\0';
		else
		{
			fclose(fp);
			::LogMsg("Error Title line %s in %s", szLine, pszFile);
			return false;
		}

		ANI_INFO infoAni;

		int nFrameAmount = 0;
		if (1 != fscanf(fp, "FrameAmount=%d\n", &nFrameAmount))
		{
			fclose(fp);
			::LogMsg("FrameAmount error in [%s] of %s", szTitle, pszFile);
			return false;
		}

		nFrameAmount %= 64;

		for (int i = 0; i < nFrameAmount; i++)
		{
			char szFormat[MAX_PATH] = "";
			sprintf(szFormat, "Frame%d=%s\n", i, "%s");

			char szFile[MAX_PATH] = "";
			if (1 != fscanf(fp, szFormat, szFile))
			{
				fclose(fp);
				::LogMsg("%s error in [%s] of %s", szFormat, szTitle, pszFile);
				return false;
			}

			infoAni.strIndex = szTitle;
			infoAni.setFrame.push_back(std::string(szFile));
		}
		m_setAniInfo.push_back(infoAni);
	}
	return true;
}

ANI_INFO* CAniFile::Find(const char* pszIndex)
{
	for (VECTOR_ANIINFO::iterator it = m_setAniInfo.begin(); it != m_setAniInfo.end(); it++)
	{
		if (pszIndex && 0 == strcmp(pszIndex, it->strIndex.c_str()))
			return &(*it);
	}
	return NULL;
}

int CAniFile::GetFrameAmount(const char* pszIndex)
{
	ANI_INFO* pInfo = this->Find(pszIndex);
	if (!pInfo)
		return 0;
	return pInfo->setFrame.size();
}

const char* CAniFile::GetFrame(const char* pszIndex, UINT uFrame)
{
	ANI_INFO* pInfo = this->Find(pszIndex);
	if (!pInfo)
		return NULL;
	return pInfo->GetFrame(uFrame);
}
