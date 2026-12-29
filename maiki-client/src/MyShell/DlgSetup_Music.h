#if !defined(AFX_DLGSETUP_MUSIC_H__127BD62A_AEFF_4C3F_BCC6_93B34DB77022__INCLUDED_)
#define AFX_DLGSETUP_MUSIC_H__127BD62A_AEFF_4C3F_BCC6_93B34DB77022__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "mybutton.h"
#include "mycheck.h"
#include "mystatic.h"
#include "MySlider.h"
#include "MyImage.h"

inline void SplitVolumeData ( int nData, BOOL* pOn, int* pnVolume )
{
	if ( nData == -1 )
	{
		*pOn = 1 ;
		*pnVolume = 75 ;
	}
	else
	{
		*pnVolume = nData / 10 ;
		*pOn = nData % 10 ;
	}
}

class CDlgSetup_Music : public CMyDialog
{
public:
	void SetMusicData ( int nData ) ;
	void SetSoundData ( int nData ) ;
	void SetSliderStatic();
	void Show(int x,int y);
	CDlgSetup_Music(CWnd* pParent = NULL);

	BOOL	m_bMusic;
	int		m_nMusicVolume;
	BOOL	m_bSound;
	int		m_nSoundVolume;

	enum { IDD = IDD_DIALOG_SETUP_MUSIC };
	CMyImage	m_ImgSound1;
	CMyImage	m_ImgSound2;
	CMySlider	m_SliderSound;
	CMySlider	m_SliderMusic;
	CMyStatic	m_StaSound;
	CMyStatic	m_StaMusic;
	CMyCheck	m_SoundChk;
	CMyCheck	m_MusicChk;
	CMyButton	m_SoundRightBtn;
	CMyButton	m_SoundLeftBtn;
	CMyButton	m_MusicRightBtn;
	CMyButton	m_MusicLeftBtn;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnChkMusic();
	afx_msg void OnChkSound();
	afx_msg void OnBtnMusicleft();
	afx_msg void OnBtnMusicright();
	afx_msg void OnBtnSoundleft();
	afx_msg void OnBtnSoundright();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSetupMusicProbe ;
};

#endif
