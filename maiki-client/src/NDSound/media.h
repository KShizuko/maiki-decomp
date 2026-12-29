
#include <dshow.h>
#include <commctrl.h>
#include <commdlg.h>
#include <stdio.h>
#include <tchar.h>
 
 

enum PLAYSTATE {Stopped, Paused, Running, Init};
 


class CMedia{
private:
	
	HWND      m_hApp;
	HINSTANCE m_hInst;
	BOOL      m_bAudioOnly;
	LONG      m_lVolume;
	DWORD     m_dwGraphRegister;
	PLAYSTATE m_psCurrent;
	int		  m_iLoopTime;

	IGraphBuilder *pGB ;
	IMediaControl *pMC ;
	IMediaEventEx *pME ;
	IVideoWindow  *pVW ;
	IBasicAudio   *pBA ;
	IBasicVideo   *pBV ;
	IMediaSeeking *pMS ;


	void CheckVisibility(void);
	void CloseInterfaces(void);


public: 
	CMedia() {	m_bAudioOnly=FALSE;
				m_lVolume=80;
				m_dwGraphRegister=0;
				m_psCurrent=Stopped;
				pGB=NULL;
				pMC=NULL;
				pME=NULL;
				pVW=NULL;
				pBA=NULL;
				pBV=NULL;
				pMS=NULL;
		}

	~CMedia(){Close();}
	BOOL	PlayMedia(HWND hwnd ,char * szFileName,int nloop);
	void	Close(void);
	void	Pause(void);
	void	Stop(void); 
	int		SetVolume(int nVolume);
 
	BOOL	IsPlaying(void);
	HRESULT PlayMovieInWindow(char * szFile); 
	TCHAR     m_szFileName[MAX_PATH];
  



};
