// DialogCall.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "DialogCall.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDialogCall dialog


CDialogCall::CDialogCall(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogCall::IDD, pParent)
{
	
	//{{AFX_DATA_INIT(CDialogCall)
	m_Call = _T("");
	m_Frequency = 0.0;
	m_Towers = 0;
	//}}AFX_DATA_INIT
}


void CDialogCall::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogCall)
	DDX_Text(pDX, IDC_EDIT_CALL, m_Call);
	DDV_MaxChars(pDX, m_Call, 5);
	DDX_Text(pDX, IDC_EDIT_FREQUENCY, m_Frequency);
	DDV_MinMaxDouble(pDX, m_Frequency, 0.5, 1.7);
	DDX_Text(pDX, IDC_EDIT_TOWERS, m_Towers);
	DDV_MinMaxUInt(pDX, m_Towers, 1, 8);
	//}}AFX_DATA_MAP
	char str[150];
	if((m_Call=="")&&(pDX->m_bSaveAndValidate))
	{
		sprintf_s(str,150,"ERROR:Call letters must be defined.");
		AfxMessageBox(str);
		DDX_Text(pDX, IDC_EDIT_CALL, m_Call);
		pDX->Fail();
	}
/*	if(((m_Frequency<.5)||(m_Frequency>1.7)) && (pDX->m_bSaveAndValidate))
	{
		sprintf_s(str,150,"ERROR:Frequency must be between 0.5 and 1.7");
		AfxMessageBox(str);
		DDX_Text(pDX, IDC_EDIT_FREQUENCY, m_Frequency);
		pDX->Fail();
	}*/
}


BEGIN_MESSAGE_MAP(CDialogCall, CDialog)
	//{{AFX_MSG_MAP(CDialogCall)
	ON_BN_CLICKED(ID_MYHELP, OnHelp)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDialogCall message handlers


void CDialogCall::OnHelp() 
{
	::HtmlHelp(NULL, "Phasor.chm::/html/phas410u.htm", HH_DISPLAY_TOPIC, 0);
}

BOOL CDialogCall::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
