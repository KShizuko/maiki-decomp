#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Music.h"
#include "Hero.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSetup_Music::CDlgSetup_Music(CWnd* pParent )
	: CMyDialog(CDlgSetup_Music::IDD, pParent)
{
	m_nMusicVolume = -1 ;
	m_nSoundVolume = -1 ;
	m_bMusic = FALSE ;
	m_bSound = FALSE ;
}


void CDlgSetup_Music::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1586, m_ImgSound1);
	DDX_Control(pDX, 1587, m_ImgSound2);
	DDX_Control(pDX, IDC_SLIDER_SOUND, m_SliderSound);
	DDX_Control(pDX, IDC_SLIDER_MUSIC, m_SliderMusic);
	DDX_Control(pDX, IDC_STA_SOUND, m_StaSound);
	DDX_Control(pDX, IDC_STA_MUSIC, m_StaMusic);
	DDX_Control(pDX, IDC_CHK_SOUND, m_SoundChk);
	DDX_Control(pDX, IDC_CHK_MUSIC, m_MusicChk);
	DDX_Control(pDX, IDC_BTN_SOUNDRIGHT, m_SoundRightBtn);
	DDX_Control(pDX, IDC_BTN_SOUNDLEFT, m_SoundLeftBtn);
	DDX_Control(pDX, IDC_BTN_MUSICRIGHT, m_MusicRightBtn);
	DDX_Control(pDX, IDC_BTN_MUSICLEFT, m_MusicLeftBtn);
}

BEGIN_MESSAGE_MAP(CDlgSetup_Music, CMyDialog)
	ON_BN_CLICKED(IDC_CHK_MUSIC, OnChkMusic)
	ON_BN_CLICKED(IDC_CHK_SOUND, OnChkSound)
	ON_BN_CLICKED(IDC_BTN_MUSICLEFT, OnBtnMusicleft)
	ON_BN_CLICKED(IDC_BTN_MUSICRIGHT, OnBtnMusicright)
	ON_BN_CLICKED(IDC_BTN_SOUNDLEFT, OnBtnSoundleft)
	ON_BN_CLICKED(IDC_BTN_SOUNDRIGHT, OnBtnSoundright)
END_MESSAGE_MAP()

void CDlgSetup_Music::SetMusicData(int nData)
{
	SplitVolumeData ( nData, &m_bMusic, &m_nMusicVolume ) ;
}

void CDlgSetup_Music::SetSoundData(int nData)
{
	SplitVolumeData ( nData, &m_bSound, &m_nSoundVolume ) ;
}

void CDlgSetup_Music::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		m_ImgSound2.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ImgSound1.Show(m_Pnt.x+x,m_Pnt.y+y);

		m_MusicChk.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_SoundChk.Show(m_Pnt.x+x,m_Pnt.y+y);

		m_StaMusic.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_StaSound.Show(m_Pnt.x+x,m_Pnt.y+y);

		m_SliderSound.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_SliderMusic.Show(m_Pnt.x+x,m_Pnt.y+y);

		m_SoundLeftBtn.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_MusicLeftBtn.Show(m_Pnt.x+x,m_Pnt.y+y);

		m_SoundRightBtn.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_MusicRightBtn.Show(m_Pnt.x+x,m_Pnt.y+y);
	}
}

LRESULT CDlgSetup_Music::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_HSCROLL )
	{
		if (wParam == 0x65)
		{
			if(m_MusicChk.GetCheckValue()==1)
			{
				m_nMusicVolume = m_SliderMusic.GetSliderValue ( ) ;
				DXSetMusicVolume ( m_nMusicVolume ) ;
				g_objHero.SetMusicVolume(m_nMusicVolume);
			}
			else
			{
				m_nMusicVolume = 0 ;
				DXSetMusicVolume (0) ;
				g_objHero.SetMusicVolume(0);
			}

			if (m_SoundChk.GetCheckValue()==1)
			{
				m_nSoundVolume = m_SliderSound.GetSliderValue();
				DXSetSoundVolume(m_nSoundVolume);
			}
			else
			{
				m_nSoundVolume = 0;
				DXSetSoundVolume(0);
			}
		}
		SetSliderStatic();
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgSetup_Music::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgSetup_Music::GetDlgRect(rect);
	m_MusicChk.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_SoundChk.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_SoundLeftBtn.Init(rect.left,rect.top,"PublicSelectL");
	m_MusicLeftBtn.Init(rect.left,rect.top,"PublicSelectL");
	m_SoundRightBtn.Init(rect.left,rect.top,"PublicSelectR");
	m_MusicRightBtn.Init(rect.left,rect.top,"PublicSelectR");

	m_SliderMusic.Init(rect.left,rect.top,"PublicBtnDrag");
	m_SliderMusic.SetSliderWidth ( 108 ) ;
	m_SliderMusic.SetMaxValue ( 100 ) ;

	m_SliderSound.Init(rect.left,rect.top,"PublicBtnDrag");
	m_SliderSound.SetSliderWidth ( 108 ) ;
	m_SliderSound.SetMaxValue ( 100 ) ;

	m_StaMusic.Init(rect.left,rect.top,0,NULL,"SetupSash2");
	m_StaSound.Init(rect.left,rect.top,0,NULL,"SetupSash2");
	m_ImgSound2.Init(rect.left,rect.top,"DialogSetSound2",2);
	m_ImgSound1.Init(rect.left,rect.top,"DialogSetSound1",2);
	m_SliderMusic.SetSliderValue(m_nMusicVolume, TRUE);
	BOOL bMusic = m_bMusic == 1;
	m_MusicChk.SetCheckValue(bMusic);
	m_SliderMusic.EnableWindow(bMusic);
	m_MusicLeftBtn.EnableWindow(bMusic);
	m_MusicRightBtn.EnableWindow(bMusic);
	m_SliderSound.SetSliderValue(m_nSoundVolume, TRUE);
	BOOL bSound = m_bSound != 0;
	m_SoundChk.SetCheckValue(bSound);
	m_SliderSound.EnableWindow(bSound);
	m_SoundLeftBtn.EnableWindow(bSound);
	m_SoundRightBtn.EnableWindow(bSound);
	SetSliderStatic();
	return TRUE;
}

void CDlgSetup_Music::SetSliderStatic()
{
	char strValue[16];

	itoa(m_SliderSound.GetSliderValue(),strValue,10);
	m_StaSound.SetWindowText(strValue);

	itoa(m_SliderMusic.GetSliderValue(),strValue,10);
	m_StaMusic.SetWindowText(strValue);
}

void CDlgSetup_Music::OnChkMusic()
{
	if (m_MusicChk.GetCheckValue()==1)
	{
		m_bMusic = 1 ;
		m_nMusicVolume = m_SliderMusic.GetSliderValue();
		DXSetMusicVolume(m_nMusicVolume);
		g_objHero.SetMusicVolume(m_nMusicVolume);
		m_SliderMusic.EnableWindow();
		m_MusicLeftBtn.EnableWindow (true);
		m_MusicRightBtn.EnableWindow (true);
		g_objHero.SetData4F9C ( 1 ) ;
	}
	else
	{
		m_bMusic = 0 ;
		m_nMusicVolume = 0 ;
		DXSetMusicVolume ( 0 ) ;
		g_objHero.SetMusicVolume(0);
		m_SliderMusic.EnableWindow(false);
		m_MusicLeftBtn.EnableWindow (false);
		m_MusicRightBtn.EnableWindow (false);
		g_objHero.SetData4F9C ( 0 ) ;
	}
}

void CDlgSetup_Music::OnChkSound()
{
	if (m_SoundChk.GetCheckValue()==1)
	{
		m_bSound = 1 ;
		m_nSoundVolume = m_SliderSound.GetSliderValue() ;
		DXSetSoundVolume(m_nMusicVolume);
		m_SliderSound.EnableWindow(true);
		m_SoundLeftBtn.EnableWindow (true);
		m_SoundRightBtn.EnableWindow (true);
	}
	else
	{
		m_bSound = 0 ;
		m_nSoundVolume = 0 ;
		DXSetSoundVolume(0);
		m_SliderSound.EnableWindow(false);
		m_SoundLeftBtn.EnableWindow (false);
		m_SoundRightBtn.EnableWindow (false);
	}
}

void CDlgSetup_Music::OnBtnMusicleft()
{
	m_nMusicVolume = m_SliderMusic.GetSliderValue() - 1;
	m_SliderMusic.SetSliderValue(m_nMusicVolume, TRUE);
}

void CDlgSetup_Music::OnBtnMusicright()
{
	m_nMusicVolume = m_SliderMusic.GetSliderValue() + 2;
	m_SliderMusic.SetSliderValue(m_nMusicVolume, TRUE);
}

void CDlgSetup_Music::OnBtnSoundleft()
{
	m_nSoundVolume = m_SliderSound.GetSliderValue() -1;
	m_SliderSound.SetSliderValue(m_nSoundVolume, TRUE);
}

void CDlgSetup_Music::OnBtnSoundright()
{
	m_nSoundVolume = m_SliderSound.GetSliderValue() +2;
	m_SliderSound.SetSliderValue(m_nSoundVolume, TRUE);
}
