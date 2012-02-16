// Phasor.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Phasor.h"

#include "MainFrm.h"
#include "PhasorDoc.h"
#include "PhasorView.h"
#include "DataView.h"
#include <math.h>
#include "Splash.h"
#include ".\phasor.h"
#include "setdpi.h"
#include "LoginDialog.h"
#include "RegisterDialog.h"
#include "SupportDialog.h"
#include "ProxyDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//global vars
BOOL b_IsImporting=FALSE;
BOOL HARRIS=FALSE;

/* C:\Development\WestbergConsulting\Projects\Phasor\nitrolm\920ScqM1rKHUVKwm6EZ8.ser (12/15/2008 11:08:32 AM)
   StartOffset: 00000000, EndOffset: 000000A1, Length: 000000A2 */

unsigned char phasorKey[162] = {
	0x30, 0x81, 0x9F, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86, 0xF7, 
	0x0D, 0x01, 0x01, 0x01, 0x05, 0x00, 0x03, 0x81, 0x8D, 0x00, 0x30, 0x81, 
	0x89, 0x02, 0x81, 0x81, 0x00, 0x85, 0x4D, 0x8E, 0x21, 0x2F, 0x97, 0x1D, 
	0x92, 0x9F, 0x32, 0x92, 0xD7, 0x03, 0x95, 0xC4, 0x55, 0xD9, 0x90, 0x46, 
	0x62, 0x88, 0x99, 0x20, 0xA2, 0xDC, 0x03, 0x0B, 0xF9, 0x24, 0xC9, 0xD3, 
	0x8D, 0x7C, 0xC6, 0x0F, 0xCF, 0xB1, 0x30, 0x9B, 0x26, 0x86, 0x4B, 0xB4, 
	0xAF, 0x91, 0x2C, 0xD5, 0x5E, 0x93, 0x65, 0xC7, 0x3F, 0x3F, 0x1E, 0x15, 
	0x20, 0xF6, 0x52, 0x02, 0xE0, 0xB0, 0xED, 0x58, 0xB0, 0xC6, 0xB4, 0x08, 
	0xCD, 0x3D, 0x9D, 0x92, 0x51, 0x93, 0x1A, 0xC7, 0x0A, 0x4E, 0x64, 0x2E, 
	0xED, 0xAA, 0x59, 0x8C, 0x04, 0x34, 0x3C, 0x34, 0x52, 0xA8, 0x40, 0x2A, 
	0x0A, 0x51, 0xB6, 0x0C, 0xB7, 0xAD, 0x85, 0xB5, 0xD0, 0x2A, 0xCE, 0x7E, 
	0x16, 0xE5, 0xA2, 0xDC, 0xB6, 0xED, 0xA4, 0xA9, 0x1B, 0x29, 0x1A, 0xA3, 
	0x36, 0xD9, 0x6D, 0xE1, 0x9A, 0x5B, 0x26, 0x18, 0xD4, 0x7B, 0x34, 0x03, 
	0xE1, 0x02, 0x03, 0x01, 0x00, 0x01
};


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
	ON_COMMAND(ID_FILE_RELEASELICENSE, &CPhasorApp::OnFileReleaselicense)
	ON_COMMAND(ID_HELP_CONTACTSUPPORT, &CPhasorApp::OnHelpContactsupport)
	ON_COMMAND(ID_HELP_CHECKFORUPDATES, &CPhasorApp::OnHelpCheckforupdates)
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

	//setup GDI+
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CPhasorDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CDataView));
	AddDocTemplate(pDocTemplate);

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	//do nitrolm checking
	//make sure we have a nitrolm license
	addProductKey(PHASOR_PRODUCT, phasorKey, 162);
	int ret = DoNitroLMLogin();
	
	if(ret != RESPONSE_OK)
	{
		return FALSE;
	}

	LPNAMEVALUE val = getCustomValue("", PHASOR_PRODUCT, "HARRIS");
	if(val != NULL)
	{
		if(_strcmpi(val->value, "true")==0)
			HARRIS = TRUE;
		else
			HARRIS = FALSE;

		freeCustomValue(val);
	}
	else
	{
		HARRIS = FALSE;
	}

    /*** Begin modification of default InitInstance ***/
    
    m_nCurView = 0;        // Save index of the currently active view class
    
    // Keep array of views as member of WinApp
    
    CView* pActiveView = ((CFrameWnd*) m_pMainWnd)->GetActiveView();

    m_pViews[0] = pActiveView;
    m_pViews[1] = (CView*) new CPhasorView;
    
    CDocument* pCurrentDoc =
     ((CFrameWnd*) m_pMainWnd)->GetActiveDocument();
    
    // Initialize a CCreateContext to point to the active document.
    // With this context, the new view is added to the document
    // when the view is created in CView::OnCreate().
    CCreateContext newContext;
    newContext.m_pNewViewClass = NULL;
    newContext.m_pNewDocTemplate = NULL;
    newContext.m_pLastView = NULL;
    newContext.m_pCurrentFrame = NULL;
    newContext.m_pCurrentDoc = pCurrentDoc;
    
    // The ID of the initial active view is AFX_IDW_PANE_FIRST.
    // Incrementing this value by one for additional views works
    // in the standard document/view case but the technique cannot
    // be extended for the CSplitterWnd case.
    UINT viewID[2];
    viewID[1] = AFX_IDW_PANE_FIRST + 1;
    CRect rect(0, 0, 0, 0); // gets resized later
    
    // Need to cast pointers to have correct Create functions called
	// CForm2 is CFormView::Create
	for ( int nView=1; nView<NUMVIEWS; nView++ )
    {
        // Create the new view. In this example, the view persists for
        // the life of the application. The application automatically
        // deletes the view when the application is closed.
        m_pViews[nView]->Create(NULL, NULL,
				(AFX_WS_DEFAULT_VIEW & ~WS_VISIBLE),
			// views are created with the style of AFX_WS_DEFAULT_VIEW
			// In MFC 4.0, this is (WS_BORDER | WS_VISIBLE | WS_CHILD)
		                rect, m_pMainWnd,
				viewID[nView], &newContext);
    }

    // When a document template creates a view, the WM_INITIALUPDATE
    // message is sent automatically. However, this code must
    // explicitly send the message, as follows.
    ((CPhasorView*)m_pViews[1])->OnInitialUpdate();
    
    /*** End modification of default InitInstance ***/

	// The one and only window has been initialized, so show and update it.
	m_pMainWnd->ShowWindow(SW_SHOW);
	m_pMainWnd->UpdateWindow();

CDialogRunOnce dlg;
POSITION p=pDocTemplate->GetFirstDocPosition();
	CPhasorDoc *pDoc=dynamic_cast<CPhasorDoc *>(pDocTemplate->GetNextDoc(p));
	if(pDoc->FirstRun)
	{
		dlg.DoModal();
		pDoc->DoProperties(); //if it is the first time running, open the property sheet for them.
	}

	//check for application updates
	CheckForUpdates(true);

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
		CRegisterDialog dlg1;
		CProxyDialog dlg2;
		CString Section;
		Section.LoadString(IDS_REG_SECTION);
		CString Entry;
		Entry.LoadString(IDS_REG_EMAIL);
		dlg.m_Email=GetProfileString(Section, Entry, "");
		Entry.LoadString(IDS_REG_CORPID);
		dlg.m_CorpId=GetProfileString(Section, Entry, "");

		if(message != NULL)
			dlg.m_Error = message;

		int dlg_ret = dlg.DoModal();
		switch(dlg_ret)
		{
			case IDOK:
				//see if we need to do a password reset
				if(dlg.m_ForgotPassword)
				{
					ret = resetPassword((char *)(LPCTSTR)dlg.m_Email, "LIC-westberg");
				}
				else
				{
					ret = getLicense((char *)(LPCTSTR)dlg.m_Email, (char *)(LPCTSTR)dlg.m_Password, (char *)(LPCTSTR)dlg.m_CorpId, PHASOR_PRODUCT, PHASOR_VERSION, "L", 365, "LIC-westberg", FALSE);
					if(ret == RESPONSE_OK)
					{
						//save off e-mail and corpid for next time
						Entry.LoadString(IDS_REG_EMAIL);
						WriteProfileString(Section, Entry, dlg.m_Email);
						Entry.LoadString(IDS_REG_CORPID);
						WriteProfileString(Section, Entry, dlg.m_CorpId);
					}
				}
			break;
			case IDCANCEL:
				return -1;
			break;
			case IDC_BUTTON_REGISTER:
				//open up the user registration dialog
				if(!dlg.m_Email.IsEmpty())
					dlg1.m_Email = dlg.m_Email;
				if(!dlg.m_Password.IsEmpty())
					dlg1.m_Password = dlg.m_Password;
				dlg_ret = dlg1.DoModal();
				if(dlg_ret == IDCANCEL) //they clicked back to login
					ret = -1;
			break;
			case IDC_BUTTON_PROXY:
				//open the proxy settings dialog
				dlg_ret = dlg2.DoModal();
				if(dlg_ret == IDC_BUTTON_CLEAR)
				{
					clearProxy();
				}
				else if(dlg_ret == IDOK)
				{
					setProxy(dlg2.m_Host.GetBuffer(), dlg2.m_Port, dlg2.m_User.GetBuffer(), dlg2.m_Pass.GetBuffer());
				}

				ret = -1; //back to login screen now
			break;
		}
	}
	else
	{
		//we have a valid license.  try to push it out another 365 days
		ret = renewLicense(PHASOR_PRODUCT, PHASOR_VERSION, 365);

        if(ret == RESPONSE_OK || ret == RESPONSE_NO_CONNECT)
        {
		    LicenseData *ld = getLicenseInfo(PHASOR_PRODUCT);
		    if(ld->daysleft < 20)
		    {
			    AfxMessageBox("You have less than 20 days remaining on this license.\nContact tech support to extend your license.\nsupport@westbergconsulting.com", MB_ICONEXCLAMATION | MB_OK);
		    }
		    ld = freeLicenseInfo(ld);
        }

        //we know validate succeeded above, so make sure we're still ok regardless of what happened with renewLicense
        ret = RESPONSE_OK;
	}

	//recurse until we get either a valid signon or a cancel
	if(ret > RESPONSE_OK)
		ret = DoNitroLMLogin(getErrorText(ret));
	else if (ret < RESPONSE_OK)
		ret = DoNitroLMLogin(); //they clicked back to login from reg screen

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

	if(HARRIS)
		SetDlgItemText(IDC_STATIC_FOR_HARRIS, "for Harris");

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

int CPhasorApp::ExitInstance()
{
	//shutdown the nitrolm dll gracefully
	gracefulShutdown();

	//shutdown GDI+
	GdiplusShutdown(gdiplusToken);

	return CWinApp::ExitInstance();
}

void CPhasorApp::OnFileReleaselicense()
{
	int ret = AfxMessageBox("Releasing this license allows you to re-use it on another computer.\nDo you want to immediately release this license?", MB_ICONEXCLAMATION | MB_YESNO);
	if(ret == IDYES)
	{
		ret = releaseLicense(PHASOR_PRODUCT, PHASOR_VERSION, FALSE);
		if(ret == RESPONSE_RELEASED)
		{
			ret = AfxMessageBox("License has been Released.  The application will now close.", MB_ICONEXCLAMATION | MB_OK);
		
			//shutdown the nitrolm dll gracefully
			gracefulShutdown();
			ExitProcess(0);
		}
		else
		{
			CString msg = CString("Release Failed - ") + CString(getErrorText(ret));
			AfxMessageBox(msg);
		}

	}
}

void CPhasorApp::OnHelpContactsupport()
{
	//show the dialog
	CSupportDialog dlg;
	dlg.DoModal();
}

void CPhasorApp::OnHelpCheckforupdates()
{
	CheckForUpdates(false);
}

void CPhasorApp::CheckForUpdates(bool trayOnly)
{
#ifdef NDEBUG
	STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory( &si, sizeof(si) );
    si.cb = sizeof(si);
    ZeroMemory( &pi, sizeof(pi) );

	if(trayOnly)
	{
		// Start the child process. 
		if( !CreateProcess( NULL,   // No module name 
			"PhasorProfessionalUpdate.exe /Tray",
			NULL,           // Process handle not inheritable
			NULL,           // Thread handle not inheritable
			FALSE,          // Set handle inheritance to FALSE
			0,              // No creation flags
			NULL,           // Use parent's environment block
			NULL,           // Use parent's starting directory 
			&si,            // Pointer to STARTUPINFO structure
			&pi )           // Pointer to PROCESS_INFORMATION structure
		) 
		{
			AfxMessageBox("Couldn't run PhasorProfessionalUpdate.exe.  Try to execute manually.", MB_ICONERROR);
			return;
		}
	}
	else
	{
		// Start the child process. 
		if( !CreateProcess( NULL,   // No module name 
			"PhasorProfessionalUpdate.exe",
			NULL,           // Process handle not inheritable
			NULL,           // Thread handle not inheritable
			FALSE,          // Set handle inheritance to FALSE
			0,              // No creation flags
			NULL,           // Use parent's environment block
			NULL,           // Use parent's starting directory 
			&si,            // Pointer to STARTUPINFO structure
			&pi )           // Pointer to PROCESS_INFORMATION structure
		) 
		{
			AfxMessageBox("Couldn't run PhasorProfessionalUpdate.exe.  Try to execute manually.", MB_ICONERROR);
			return;
		}
	}

    // Wait until child process exits.
    //WaitForSingleObject( pi.hProcess, INFINITE );

    // Close process and thread handles. 
    CloseHandle( pi.hProcess );
    CloseHandle( pi.hThread );
#endif
}

CView* CPhasorApp::SwitchView( UINT nIndex )
{
    ASSERT( nIndex >=0 && nIndex < NUMVIEWS );
    
    CView* pNewView = m_pViews[nIndex];
    
    CView* pActiveView =
    ((CFrameWnd*) m_pMainWnd)->GetActiveView();
    
    if ( !pActiveView )    // No currently active view
        return NULL;
    
    if ( pNewView == pActiveView )    // Already there
        return pActiveView;
        
    m_nCurView = nIndex;    // Store the new current view's index
    
    // exchange view window ID's so RecalcLayout() works
    UINT temp = ::GetWindowLong(pActiveView->m_hWnd, GWL_ID);
    ::SetWindowLong(pActiveView->m_hWnd, GWL_ID,
          ::GetWindowLong(pNewView->m_hWnd, GWL_ID));
    ::SetWindowLong(pNewView->m_hWnd, GWL_ID, temp);

    // Display and update the new current view - hide the old one    
    pActiveView->ShowWindow(SW_HIDE);
    pNewView->ShowWindow(SW_SHOW);
    ((CFrameWnd*) m_pMainWnd)->SetActiveView(pNewView);
    ((CFrameWnd*) m_pMainWnd)->RecalcLayout();
    pNewView->Invalidate();
    return pActiveView;
}