// Phasor.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Phasor.h"

#include "MainFrm.h"
#include "PhasorDoc.h"
#include "PhasorView.h"
#include <math.h>
#include "Splash.h"
#include ".\phasor.h"
#include "setdpi.h"
#include "LoginDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//global vars
BOOL b_IsImporting=FALSE;

/////////////////////////////////////////////////////////////////////////////
// CPhasorApp

BEGIN_MESSAGE_MAP(CPhasorApp, CWinApp)
	//{{AFX_MSG_MAP(CPhasorApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
	ON_COMMAND(ID_FILE_IMPORTPP2, OnFileImportpp2)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPhasorApp construction

CPhasorApp::CPhasorApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CPhasorApp object

CPhasorApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CPhasorApp initialization

BOOL CPhasorApp::InitInstance()
{
	// CG: The following block was added by the Splash Screen component.
\
	{
\
		CCommandLineInfo cmdInfo;
\
		ParseCommandLine(cmdInfo);
\

\
		CSplashWnd::EnableSplashScreen(cmdInfo.m_bShowSplash);
\
	}
CString Key;
//	Key.LoadString(AFX_IDS_APP_TITLE);
	Key.LoadString(IDS_REG_KEY);
	SetRegistryKey(Key);
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
//	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
//	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	// Change the registry key under which our settings are stored.
	// You should modify this string to be something appropriate
	// such as the name of your company or organization.
//	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CPhasorDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CPhasorView));
	AddDocTemplate(pDocTemplate);

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The one and only window has been initialized, so show and update it.
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();

	//do nitrolm checking
	//make sure we have a nitrolm license
	//int ret = DoNitroLMLogin();
	//
	//if(ret != RESPONSE_OK)
	//	return FALSE;
	
CDialogRunOnce dlg;
POSITION p=pDocTemplate->GetFirstDocPosition();
	CPhasorDoc *pDoc=dynamic_cast<CPhasorDoc *>(pDocTemplate->GetNextDoc(p));
	if(pDoc->FirstRun)
	{
		dlg.DoModal();
		pDoc->DoProperties(); //if it is the first time running, open the property sheet for them.
	}
	return TRUE;
}

/**
 * return 0 for success.  -1 for error
 */
int CPhasorApp::DoNitroLMLogin(const char *message)
{
	int ret = validate(PHASOR_PRODUCT, PHASOR_VERSION);

	if(ret != RESPONSE_OK)
	{
		CLoginDialog dlg;
		dlg.m_Email = "";
		dlg.m_CorpId = "";
		if(message != NULL)
			dlg.m_Error = message;

		int dlg_ret = dlg.DoModal();
		switch(dlg_ret)
		{
			case IDOK:
				ret = getLicense((char *)(LPCTSTR)dlg.m_Email, (char *)(LPCTSTR)dlg.m_Password, (char *)(LPCTSTR)dlg.m_CorpId, PHASOR_PRODUCT, PHASOR_VERSION, "L", 30, "LIC-westberg", FALSE);
			break;
			case IDCANCEL:
				return -1;
			break;
		}
	}

	//recurse until we get either a valid signon or a cancel
	if(ret != RESPONSE_OK)
		ret = DoNitroLMLogin(getErrorText(ret));

	return ret;
}


/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	CSetDPI dpi;

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CPhasorApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CPhasorApp commands

//////////////////////////////////////////////////////////////////////
// CPhasor Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


BOOL CPhasorApp::PreTranslateMessage(MSG* pMsg)
{
	// CG: The following lines were added by the Splash Screen component.
	if (CSplashWnd::PreTranslateAppMessage(pMsg))
		return TRUE;

	return CWinApp::PreTranslateMessage(pMsg);
}

void CPhasorApp::OnFileImportpp2()
{
	b_IsImporting = TRUE;
	CWinApp::OnFileOpen();
	b_IsImporting = FALSE;
}

BOOL CAboutDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
