// ProxyDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Phasor.h"
#include "ProxyDialog.h"


// CProxyDialog dialog

IMPLEMENT_DYNAMIC(CProxyDialog, CDialog)

CProxyDialog::CProxyDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CProxyDialog::IDD, pParent)
	, m_Host(_T(""))
	, m_Port(0)
	, m_User(_T(""))
	, m_Pass(_T(""))
{

}

CProxyDialog::~CProxyDialog()
{
}

void CProxyDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDialogCall)
	DDX_Text(pDX, IDC_EDIT_HOST, m_Host);
	DDV_MaxChars(pDX, m_Host, 250);
	DDX_Text(pDX, IDC_EDIT_PORT, m_Port);
	DDV_MinMaxUInt(pDX, m_Port, 0, 65535);
	DDX_Text(pDX, IDC_EDIT_USER, m_User);
	DDV_MaxChars(pDX, m_User, 100);
	DDX_Text(pDX, IDC_EDIT_PASS, m_Pass);
	DDV_MaxChars(pDX, m_Pass, 100);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CProxyDialog, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CProxyDialog::OnBnClickedButtonClear)
END_MESSAGE_MAP()


// CProxyDialog message handlers

void CProxyDialog::OnBnClickedButtonClear()
{
	UpdateData(TRUE);
	EndDialog(IDC_BUTTON_CLEAR);
}

BOOL CProxyDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	dpi.Attach(AfxFindResourceHandle(IMAKEINTRESOURCE(IDD), RT_DIALOG),
                  m_hWnd,IDD,96.0); // 96 is the DPI

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
