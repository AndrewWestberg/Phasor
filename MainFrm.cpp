// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Phasor.h"

#include "MainFrm.h"
#include "Splash.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/**
 * verify a dll's signature
 * -1 means NOT trusted
 * 1 means trusted
 * 0 means you should prompt the user and ask them
 */
int VerifyEmbeddedSignature(LPCWSTR pwszSourceFile, char *outmessage)
{
    LONG lStatus;
    DWORD dwLastError;

    // Initialize the WINTRUST_FILE_INFO structure.

    WINTRUST_FILE_INFO FileData;
    memset(&FileData, 0, sizeof(FileData));
    FileData.cbStruct = sizeof(WINTRUST_FILE_INFO);
    FileData.pcwszFilePath = pwszSourceFile;
    FileData.hFile = NULL;
    FileData.pgKnownSubject = NULL;

    GUID WVTPolicyGUID = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    WINTRUST_DATA WinTrustData;

    // Initialize the WinVerifyTrust input data structure.

    // Default all fields to 0.
    memset(&WinTrustData, 0, sizeof(WinTrustData));

    WinTrustData.cbStruct = sizeof(WinTrustData);
    
    // Use default code signing EKU.
    WinTrustData.pPolicyCallbackData = NULL;

    // No data to pass to SIP.
    WinTrustData.pSIPClientData = NULL;

    // Disable WVT UI.
    WinTrustData.dwUIChoice = WTD_UI_NONE;

    // No revocation checking.
    WinTrustData.fdwRevocationChecks = WTD_REVOKE_NONE; 

    // Verify an embedded signature on a file.
    WinTrustData.dwUnionChoice = WTD_CHOICE_FILE;

    // Default verification.
    WinTrustData.dwStateAction = 0;

    // Not applicable for default verification of embedded signature.
    WinTrustData.hWVTStateData = NULL;

    // Not used.
    WinTrustData.pwszURLReference = NULL;

    // Default.
    WinTrustData.dwProvFlags = WTD_SAFER_FLAG;

    // This is not applicable if there is no UI because it changes 
    // the UI to accommodate running applications instead of 
    // installing applications.
    WinTrustData.dwUIContext = WTD_UICONTEXT_EXECUTE;

    // Set pFile.
    WinTrustData.pFile = &FileData;

    // WinVerifyTrust verifies signatures as specified by the GUID 
    // and Wintrust_Data.
    lStatus = WinVerifyTrustEx(
        0,
        &WVTPolicyGUID,
        &WinTrustData);

    switch (lStatus) 
    {
        case ERROR_SUCCESS:
            /*
            Signed file:
                - Hash that represents the subject is trusted.

                - Trusted publisher without any verification errors.

                - UI was disabled in dwUIChoice. No publisher or 
                    time stamp chain errors.

                - UI was enabled in dwUIChoice and the user clicked 
                    "Yes" when asked to install and run the signed 
                    subject.
            */
			sprintf_s(outmessage, 512, "The file \"%S\" is signed and the signature was verified.\n",
                pwszSourceFile);
			return 1;
        
        case TRUST_E_NOSIGNATURE:
            // The file was not signed or had a signature 
            // that was not valid.

            // Get the reason for no signature.
            dwLastError = GetLastError();
            if (TRUST_E_NOSIGNATURE == dwLastError ||
                    TRUST_E_SUBJECT_FORM_UNKNOWN == dwLastError ||
                    TRUST_E_PROVIDER_UNKNOWN == dwLastError) 
            {
                // The file was not signed.
                sprintf_s(outmessage, 512, "The file \"%S\" is not signed.\n",
                    pwszSourceFile);
            } 
            else 
            {
                // The signature was not valid or there was an error 
                // opening the file.
                sprintf_s(outmessage, 512, "An unknown error occurred trying to "
                    "verify the signature of the \"%S\" file.\n",
                    pwszSourceFile);
            }
			return 0;

        case TRUST_E_EXPLICIT_DISTRUST:
            // The hash that represents the subject or the publisher 
            // is not allowed by the admin or user.
            sprintf_s(outmessage, 512, "The signature is present, but specifically "
                "disallowed.\n");
            return -1;

        case TRUST_E_SUBJECT_NOT_TRUSTED:
            // The user clicked "No" when asked to install and run.
            sprintf_s(outmessage, 512, "The signature is present, but not "
                "trusted.\n");
            return -1;

        case CRYPT_E_SECURITY_SETTINGS:
            /*
            The hash that represents the subject or the publisher 
            was not explicitly trusted by the admin and the 
            admin policy has disabled user trust. No signature, 
            publisher or time stamp errors.
            */
            sprintf_s(outmessage, 512, "CRYPT_E_SECURITY_SETTINGS - The hash "
                "representing the subject or the publisher wasn't "
                "explicitly trusted by the admin and admin policy "
                "has disabled user trust. No signature, publisher "
                "or timestamp errors.\n");
            return -1;

		case CERT_E_CHAINING:
			sprintf_s(outmessage, 512, "A certificate chain could not be built to a trusted root authority.\n");
			return -1;

        default:
            // The UI was disabled in dwUIChoice or the admin policy 
            // has disabled user trust. lStatus contains the 
            // publisher or time stamp chain error.
            sprintf_s(outmessage, 512, "Error is: 0x%x.\n",
                lStatus);
            return -1;
    }

    return -1;
}

//key for validating the dll certificate
BYTE pubKey[270] = {
	0x30, 0x82, 0x01, 0x0A, 0x02, 0x82, 0x01, 0x01, 0x00, 0xE6, 0xE7, 0x5C, 
	0x1B, 0x1A, 0x19, 0x33, 0x43, 0x99, 0xE2, 0x67, 0x78, 0x31, 0xFD, 0x47, 
	0x0C, 0xCC, 0x9B, 0x75, 0x11, 0xF6, 0xAB, 0x2C, 0x9B, 0x71, 0x7E, 0xD3, 
	0x6B, 0x0D, 0x8C, 0x31, 0x9E, 0x8A, 0x7D, 0x4F, 0x70, 0xE2, 0x51, 0x40, 
	0x2E, 0xAA, 0xE0, 0x27, 0x4A, 0x21, 0x86, 0x2F, 0x0B, 0x4F, 0x47, 0x83, 
	0xC2, 0xD4, 0xBC, 0x17, 0xDC, 0x12, 0x00, 0xEC, 0xCE, 0x0A, 0x40, 0xD1, 
	0x52, 0xEA, 0x96, 0x30, 0x37, 0xC6, 0x38, 0x90, 0xCE, 0xF3, 0x6C, 0x3B, 
	0x9A, 0xB9, 0xD4, 0x1F, 0x69, 0x3C, 0xBB, 0x7C, 0x22, 0x93, 0x68, 0x17, 
	0xB4, 0x77, 0xB5, 0x52, 0x09, 0x07, 0x15, 0x27, 0x75, 0x87, 0x75, 0xD1, 
	0xEC, 0x31, 0xE5, 0x62, 0xCB, 0xA9, 0x36, 0xC9, 0x6E, 0x22, 0x3C, 0xF7, 
	0x55, 0xE6, 0x2D, 0xDF, 0xBC, 0xEC, 0x57, 0xA3, 0x95, 0x10, 0x30, 0x28, 
	0x1A, 0x7D, 0x69, 0x81, 0x9D, 0xF9, 0x71, 0x40, 0x08, 0xA8, 0x84, 0xD5, 
	0xF4, 0xB8, 0x2B, 0xA0, 0x7D, 0x01, 0xAE, 0xD2, 0x8F, 0xAD, 0xBC, 0x13, 
	0xA8, 0x66, 0x72, 0x01, 0x64, 0xC6, 0x6F, 0x70, 0x7D, 0xDF, 0xFA, 0x39, 
	0xF4, 0xED, 0xCB, 0x6D, 0x2F, 0x51, 0x2E, 0x7A, 0xEE, 0xF9, 0xCD, 0xEB, 
	0x35, 0x35, 0x8D, 0x12, 0x86, 0x2F, 0x00, 0x4A, 0xEB, 0x59, 0x8C, 0x16, 
	0x1D, 0x28, 0xE2, 0x2E, 0xFC, 0x24, 0x4B, 0xA9, 0xFA, 0xCD, 0x57, 0x27, 
	0xA1, 0xA7, 0x8F, 0x2B, 0x1D, 0x7F, 0x2D, 0x5F, 0xBB, 0x81, 0x84, 0x15, 
	0x3E, 0x99, 0xFE, 0x5D, 0x74, 0xDA, 0x49, 0x9C, 0x92, 0x55, 0xF2, 0xCC, 
	0xB2, 0x17, 0x43, 0x5B, 0x45, 0x96, 0xD5, 0xEB, 0xC8, 0x4E, 0xC3, 0xD0, 
	0x39, 0xE2, 0xD3, 0x71, 0x38, 0x13, 0x02, 0xC9, 0x5C, 0x00, 0xF7, 0x17, 
	0xF7, 0xEF, 0x2F, 0xDD, 0x51, 0x83, 0x1A, 0xEB, 0x9C, 0x04, 0x39, 0x02, 
	0x93, 0x02, 0x03, 0x01, 0x00, 0x01
};

int VerifyCertificate(LPCWSTR pwszSourceFile, char *outmessage)
{
	HCERTSTORE certificateStore;
	HCRYPTMSG cryptMsg;
	BYTE certInfo[256];
	memset(certInfo, 0 , 256);
	DWORD infoLength=256;
	int retVal;

	if(CryptQueryObject(CERT_QUERY_OBJECT_FILE, 
						pwszSourceFile, 
						CERT_QUERY_CONTENT_FLAG_PKCS7_SIGNED_EMBED, 
						CERT_QUERY_FORMAT_FLAG_BINARY,
						0,
						NULL,
						NULL,
						NULL,
						&certificateStore,
						&cryptMsg,
						NULL))
	{
		if(CryptMsgGetParam(cryptMsg, CMSG_SIGNER_CERT_INFO_PARAM, 0, certInfo, &infoLength))
		{
			PCERT_INFO pCertInfo = (PCERT_INFO)certInfo;
			PCCERT_CONTEXT certCtx = CertFindCertificateInStore(certificateStore,
															  X509_ASN_ENCODING | PKCS_7_ASN_ENCODING,
															  0,
															  CERT_FIND_SUBJECT_CERT,
															  pCertInfo,
															  NULL);
			if(certCtx != NULL)
			{
				if(0==memcmp(certCtx->pCertInfo->SubjectPublicKeyInfo.PublicKey.pbData,
						  pubKey,
						  certCtx->pCertInfo->SubjectPublicKeyInfo.PublicKey.cbData))
				{
					strcpy_s(outmessage, 512, "DLL Verified successfully");
					retVal = 1;
				}
				else
				{
					strcpy_s(outmessage, 512, "Certificate does not match dll certificate");
					retVal = -1;
				}
				CertFreeCertificateContext(certCtx);
			}
			else
			{
				strcpy_s(outmessage, 512, "Unable to find nitrolm certificate in dll");
				retVal = -1;
			}
		}
		else
		{
			strcpy_s(outmessage, 512, "Unable to retrieve certificate info in dll");
			retVal = -1;
		}
	}
	else
	{
		strcpy_s(outmessage, 512, "Could not open certificate store in dll");
		retVal = -1;
	}

	return retVal;
}


/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_COMMAND(ID_HELP_FINDER, OnHelpFinder)
	//}}AFX_MSG_MAP
	// Global help commands
	ON_COMMAND(ID_HELP_FINDER, CFrameWnd::OnHelpFinder)
	ON_COMMAND(ID_HELP, CFrameWnd::OnHelpFinder)
	ON_COMMAND(ID_CONTEXT_HELP, CFrameWnd::OnContextHelp)
	ON_COMMAND(ID_DEFAULT_HELP, CFrameWnd::OnHelpFinder)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{

}

CMainFrame::~CMainFrame()
{
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	if (!m_wndToolBar.Create(this) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Remove this if you don't want tool tips or a resizeable toolbar
	m_wndToolBar.SetBarStyle(m_wndToolBar.GetBarStyle() |
		CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);

	// CG: The following line was added by the Splash Screen component.
	CSplashWnd::ShowSplashScreen(this);

	//validate the nitrolm dll
	char outmessage[512];
	char inputDir[512];
	int len = GetModuleFileName(NULL, inputDir, 512);
	for(int i=len-1;i>=0;i--)
	{
		if(inputDir[i] == '\\')
		{
			inputDir[i] = 0;
			break;
		}
	}
	BOOL worked = SetCurrentDirectory(inputDir);
	int success = VerifyEmbeddedSignature(L"nitrolm.dll", outmessage);
	if(success > 0)
		int success = VerifyCertificate(L"nitrolm.dll", outmessage);

	if(success <= 0)
	{
		MessageBoxEx(NULL, outmessage, "DLL Verification Error", 0, 0);
		return -1;
	}

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CFrameWnd::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers

void CMainFrame::OnHelpFinder()
{
	::HtmlHelp(NULL, "Phasor.chm", HH_DISPLAY_TOPIC, 0);
}
