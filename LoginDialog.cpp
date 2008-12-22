// LoginDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "LoginDialog.h"
#include "SupportDialog.h"


// CLoginDialog dialog

IMPLEMENT_DYNAMIC(CLoginDialog, CDialog)

CLoginDialog::CLoginDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CLoginDialog::IDD, pParent)
	, m_Email(_T(""))
	, m_Password(_T(""))
	, m_CorpId(_T(""))
	, m_Error(_T(""))
{

}

CLoginDialog::~CLoginDialog()
{
}

void CLoginDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLoginDialog)
	DDX_Text(pDX, IDC_EDIT_EMAIL, m_Email);
	DDV_MaxChars(pDX, m_Email, 100);
	DDX_Text(pDX, IDC_EDIT_PASSWORD, m_Password);
	DDV_MaxChars(pDX, m_Password, 100);
	DDX_Text(pDX, IDC_EDIT_CORPID, m_CorpId);
	DDV_MaxChars(pDX, m_CorpId, 100);
	DDX_Text(pDX, IDC_STATIC_ERROR, m_Error);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLoginDialog, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_REGISTER, &CLoginDialog::OnBnClickedButtonRegister)
	ON_BN_CLICKED(IDC_BUTTON1, &CLoginDialog::OnBnClickedButton1)
END_MESSAGE_MAP()


// CLoginDialog message handlers

void CLoginDialog::OnBnClickedButtonRegister()
{
	UpdateData(TRUE);
	EndDialog(IDC_BUTTON_REGISTER);	
}

BOOL CLoginDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	if(m_Email != "")
	{
		GetDlgItem(IDC_EDIT_PASSWORD)->SetFocus();
		return FALSE;
	}
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CLoginDialog::OnBnClickedButton1()
{
	//popup the tech support message dialog
	CSupportDialog dlg;
	dlg.DoModal();
}
